#include <QCloseEvent>
#include <QScrollBar>
#include "qconfigurationdialog.h"

#ifndef DICOMVIEWER_LITE
#include "qconfigurationscreen.h"
#endif

#include "qlocaldatabaseconfigurationscreen.h"
#include "qlistenrisrequestsconfigurationscreen.h"
#include "qdicomdirconfigurationscreen.h"
#include "q2dviewerconfigurationscreen.h"
#include "q2dviewerlayoutconfigurationscreen.h"
#include "qexternalapplicationconfigurationscreen.h"
#include "qdpiconfigurationscreen.h"
#include "dicomviewerapplication.h"

namespace dview {

QConfigurationDialog::QConfigurationDialog(QWidget *parent, Qt::WindowFlags f)
 : QDialog(parent, f)
{
    setupUi(this);
    setWindowTitle(tr("%1 Configuration").arg(ApplicationNameString));
    setWindowFlags((this->windowFlags() | Qt::WindowMaximizeButtonHint) ^ Qt::WindowContextHelpButtonHint);

    
    Q2DViewerConfigurationScreen *q2dviewerScreen = new Q2DViewerConfigurationScreen(this);
    this->addConfigurationWidget(q2dviewerScreen, tr("2D Viewer"), BasicConfiguration);

    
    Q2DViewerLayoutConfigurationScreen *q2dviewerLayoutScreen = new Q2DViewerLayoutConfigurationScreen(this);
    this->addConfigurationWidget(q2dviewerLayoutScreen, tr("2D Viewer Layout"), BasicConfiguration);

#ifndef DICOMVIEWER_LITE
    
    QConfigurationScreen *pacsConfigurationScreen = new QConfigurationScreen(this);
    this->addConfigurationWidget(pacsConfigurationScreen, tr("PACS"), AdvancedConfiguration);
#endif

    
    QLocalDatabaseConfigurationScreen *localDatabaseScreen = new QLocalDatabaseConfigurationScreen(this);
    this->addConfigurationWidget(localDatabaseScreen, tr("Local Database"), AdvancedConfiguration);

#ifndef DICOMVIEWER_LITE
    
    QListenRisRequestsConfigurationScreen *qListenRisRequestsConfigurationScreen = new QListenRisRequestsConfigurationScreen(this);
    this->addConfigurationWidget(qListenRisRequestsConfigurationScreen, tr("RIS Listener"), AdvancedConfiguration);
#endif

    
    QDICOMDIRConfigurationScreen *dicomdirScreen = new QDICOMDIRConfigurationScreen(this);
    this->addConfigurationWidget(dicomdirScreen, tr("DICOMDIR"), AdvancedConfiguration);

    
    QExternalApplicationConfigurationScreen *externalApplicationScreen = new QExternalApplicationConfigurationScreen(this);
    this->addConfigurationWidget(externalApplicationScreen, tr("External application"), AdvancedConfiguration);

    
    QDPIConfigurationScreen *dpiScreen = new QDPIConfigurationScreen(this);
    this->addConfigurationWidget(dpiScreen, tr("Magnification"), BasicConfiguration);


    connect(m_viewAdvancedOptions, SIGNAL(stateChanged(int)), SLOT(setViewAdvancedConfiguration()));
    connect(m_optionsStack, SIGNAL(currentChanged(int)), this, SLOT(sectionChanged(int)));

    m_optionsList->setCurrentRow(0);
    m_viewAdvancedOptions->setCheckState(Qt::Checked);
}

QConfigurationDialog::~QConfigurationDialog()
{
}

void QConfigurationDialog::closeEvent(QCloseEvent *event)
{
    bool close = true;
    foreach (QWidget *screen, m_configurationScreenWidgets)
    {
        close = close && screen->close();
    }
    if (close)
    {
        event->accept();
    }
    else
    {
        event->ignore();
    }

}

void QConfigurationDialog::setViewAdvancedConfiguration()
{
    foreach (QListWidgetItem *item, m_configurationListItems.values(AdvancedConfiguration))
    {
        item->setHidden(!m_viewAdvancedOptions->isChecked());
    }
    m_optionsList->setCurrentRow(0);
}

void QConfigurationDialog::sectionChanged(int index)
{
    m_scrollArea->verticalScrollBar()->setValue(0);
    m_scrollArea->horizontalScrollBar()->setValue(0);
    for (int i = 0; i < m_optionsStack->count(); i++)
    {
        QWidget* current = m_optionsStack->widget(i);
        if (i == index) { 
            current->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        }
        else {
            current->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

        }
        current->adjustSize();
    }
    m_optionsStack->adjustSize();

}

void QConfigurationDialog::addConfigurationWidget(QWidget *widget, const QString &name, ConfigurationType type)
{
    QWidget *page = new QWidget();

    QVBoxLayout *verticalLayout = new QVBoxLayout(page);
    verticalLayout->setSpacing(6);
    verticalLayout->setMargin(9);

    QHBoxLayout *horizontalLayout = new QHBoxLayout();
    horizontalLayout->setSpacing(6);
    horizontalLayout->setMargin(0);

    QLabel *optionTitleIcon = new QLabel(page);
    optionTitleIcon->setPixmap(widget->windowIcon().pixmap(48, 48));

    horizontalLayout->addWidget(optionTitleIcon);

    QLabel *optionTitle = new QLabel(page);
    optionTitle->setAlignment(Qt::AlignVCenter);
    optionTitle->setWordWrap(false);
    optionTitle->setText(widget->windowTitle());

    horizontalLayout->addWidget(optionTitle);

    QSpacerItem *spacerItem = new QSpacerItem(101, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

    horizontalLayout->addItem(spacerItem);

    verticalLayout->addLayout(horizontalLayout);

    QFrame *line = new QFrame(page);
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);

    verticalLayout->addWidget(line);
    verticalLayout->addWidget(widget);

    m_optionsStack->addWidget(page);
    QListWidgetItem *item = new QListWidgetItem(m_optionsList);
    item->setText(name);
    item->setIcon(widget->windowIcon());

    m_configurationListItems.insert(type, item);
    m_configurationScreenWidgets.append(widget);
}

}
