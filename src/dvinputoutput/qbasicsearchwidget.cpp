#include "qbasicsearchwidget.h"

#include <QString>
#include <QCalendarWidget>

#include "dicommask.h"

namespace dview {

QBasicSearchWidget::QBasicSearchWidget(QWidget *parent)
 : QWidget(parent)
{
    setupUi(this);

    createConnections();

    initialize();
}

void QBasicSearchWidget::createConnections()
{
    connect(m_fromStudyDate, SIGNAL(dateChanged(QDate)), SLOT(checkFromDate(QDate)));
    connect(m_toStudyDate, SIGNAL(dateChanged(QDate)), SLOT(checkToDate(QDate)));
}

void QBasicSearchWidget::initialize()
{
    m_fromStudyDate->setDate(QDate::currentDate());
    m_toStudyDate->setDate(QDate::currentDate());
    
    QLocale locale;
    m_fromStudyDate->calendarWidget()->setFirstDayOfWeek(locale.firstDayOfWeek());
    m_toStudyDate->calendarWidget()->setFirstDayOfWeek(locale.firstDayOfWeek());

    m_fromStudyDate->setDisplayFormat("dd/MM/yyyy");
    m_toStudyDate->setDisplayFormat("dd/MM/yyyy");

    m_buttonGroupModality->enableAllModalitiesCheckBox(true);
    m_buttonGroupModality->enableOtherModalitiesCheckBox(true);
    m_buttonGroupModality->setExclusive(true);
    
    m_widgetHasBeenShowed = false;
}

void QBasicSearchWidget::clear()
{
    m_patientIDText->clear();
    m_patientNameText->clear();

    clearSeriesModality();

    m_anyDateRadioButton->setChecked(true);
}

void QBasicSearchWidget::setEnabledSeriesModality(bool enabled)
{
    m_buttonGroupModality->setEnabled(enabled);
    clearSeriesModality();
}

DicomMask QBasicSearchWidget::buildDicomMask()
{
    
    
    
    DicomMask mask;
    QString modalityMask;

    mask.setStudyID("");
    mask.setStudyDescription("");
    mask.setStudyTime(QTime(), QTime());
    mask.setStudyInstanceUID("");
    mask.setStudyModality("");
    mask.setPatientAge("");
    mask.setAccessionNumber("");
    mask.setReferringPhysiciansName("");
    mask.setPatientSex("");
    mask.setPatientBirth(QDate(), QDate());

    
    
    
    
    

    

    QString patientID = m_patientIDText->text().trimmed();
    mask.setPatientID(patientID);

    QString patientName = m_patientNameText->text().trimmed();
    addWildCards(patientName);
    mask.setPatientName(patientName);

    setStudyDateToDICOMMask(&mask);

    
    if (!m_buttonGroupModality->isAllModalitiesCheckBoxChecked())
    {
        mask.setSeriesDate(QDate(), QDate());
        mask.setSeriesTime(QTime(), QTime());
        mask.setSeriesModality("");
        mask.setSeriesNumber("");
        mask.setSeriesInstanceUID("");
        mask.setRequestAttributeSequence("", "");
        mask.setPPSStartDate(QDate(), QDate());
        mask.setPPStartTime(QTime(), QTime());

        if (m_buttonGroupModality->isEnabled())
        {
            
            QStringList checkedModalities = m_buttonGroupModality->getCheckedModalities();
            
            if (!checkedModalities.isEmpty())
            {
                mask.setSeriesModality(checkedModalities.first());
            }
        }
    }

    return mask;
}

void QBasicSearchWidget::setDefaultDate(DefaultDateFlags flag)
{
    switch (flag)
    {
        case AnyDate:
            m_anyDateRadioButton->setChecked(true);
            break;

        case Today:
            m_todayRadioButton->setChecked(true);
            break;

        case Yesterday:
            m_yesterdayRadioButton->setChecked(true);
            break;

        case LastWeek:
            m_lastWeekRadioButton->setChecked(true);
            break;
    }
}

void QBasicSearchWidget::setStudyDateToDICOMMask(DicomMask *mask)
{
    if (m_anyDateRadioButton->isChecked())
    {
        mask->setStudyDate(QDate(), QDate());
    }
    else if (m_todayRadioButton->isChecked())
    {
        mask->setStudyDate(QDate::currentDate(), QDate::currentDate());
    }
    else if (m_yesterdayRadioButton->isChecked())
    {
        return mask->setStudyDate(QDate::currentDate().addDays(-1), QDate::currentDate().addDays(-1));
    }
    else if (m_lastWeekRadioButton->isChecked())
    {
        return mask->setStudyDate(QDate::currentDate().addDays(-7), QDate::currentDate());
    }
    else if (m_customDateRadioButton->isChecked())
    {
        if (m_fromDateCheck->isChecked() && m_toDateCheck->isChecked())
        {
            mask->setStudyDate(m_fromStudyDate->date(), m_toStudyDate->date());
        }
        else
        {
            if (m_fromDateCheck->isChecked())
            {
                
                mask->setStudyDate(m_fromStudyDate->date(), QDate());
            }
            else if (m_toDateCheck->isChecked())
            {
                
                mask->setStudyDate(QDate(), m_toStudyDate->date());
            }
        }
    }
}

void QBasicSearchWidget::checkFromDate(QDate date)
{
    if (date > m_toStudyDate->date())
    {
        m_toStudyDate->setDate(date);
    }
}

void QBasicSearchWidget::checkToDate(QDate date)
{
    if (date < m_fromStudyDate->date())
    {
        m_fromStudyDate->setDate(date);;
    }
}

void QBasicSearchWidget::clearSeriesModality()
{
    m_buttonGroupModality->clear();
    m_buttonGroupModality->setAllModalitiesCheckBoxChecked(true);
}

void QBasicSearchWidget::showEvent(QShowEvent *event)
{
    Q_UNUSED(event);

    if (!m_widgetHasBeenShowed)
    {
        
        
        
        m_patientNameText->setFocus();
        m_widgetHasBeenShowed = true;
    }
}

void QBasicSearchWidget::addWildCards(QString &string)
{
    if (!string.isEmpty())
    {
        if (!string.startsWith("*"))
        {
            string = "*" + string;
        }
        if (!string.endsWith("*"))
        {
            string = string + "*";
        }
    }
}

QBasicSearchWidget::~QBasicSearchWidget()
{
}

}
