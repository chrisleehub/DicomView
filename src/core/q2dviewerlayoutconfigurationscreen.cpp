// note: reviewed
﻿#include "q2dviewerlayoutconfigurationscreen.h"

#include "coresettings.h"
#include "qlayoutoptionswidget.h"

#include <QMessageBox>

namespace dview {

Q2DViewerLayoutConfigurationScreen::Q2DViewerLayoutConfigurationScreen(QWidget *parent)
 : QWidget(parent)
{
    setupUi(this);
    initialize();

    connect(m_comparisonModeDivisionComboBox, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), [this](int index) {
        QString divisionString = CoreSettings::comparisonModeDivisionTypeToString(static_cast<CoreSettings::ComparisonModeDivisionType>(index));
        Settings().setValue(CoreSettings::ComparisonModeDivision, divisionString);
        QMessageBox::information(this, tr("Settings change"),
                                 tr("This change will take effect the next time the 2D viewer extension is opened or when another patient is loaded."));
    });
}

Q2DViewerLayoutConfigurationScreen::~Q2DViewerLayoutConfigurationScreen()
{
}

void Q2DViewerLayoutConfigurationScreen::initialize()
{
    QStringList modalities;
    modalities << "CR" << "CT" << "DX" << "ES" << "MG" << "MR" << "NM" << "OP" << "PT" << "RF" << "SC" << "US" << "XA" << "XC";
    foreach (const QString &modality, modalities)
    {
        m_modalitiesTabWidget->addTab(new QLayoutOptionsWidget(modality, m_modalitiesTabWidget), modality);
    }

    QString divisionSetting = Settings().getValue(CoreSettings::ComparisonModeDivision).toString();
    CoreSettings::ComparisonModeDivisionType division = CoreSettings::comparisonModeDivisionTypeFromString(divisionSetting);
    m_comparisonModeDivisionComboBox->setCurrentIndex(division);
}

}
