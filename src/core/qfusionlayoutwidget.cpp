#include "qfusionlayoutwidget.h"

#include "anatomicalplane.h"

namespace dview {

QFusionLayoutWidget::QFusionLayoutWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi(this);

    m_gridIcon2x3_1_1->setIconType("axial");
    m_gridIcon2x3_1_2->setIconType("axial");
    m_gridIcon2x3_1_3->setIconType("coronal");
    m_gridIcon2x3_1_4->setIconType("coronal");
    m_gridIcon2x3_1_5->setIconType("sagital");
    m_gridIcon2x3_1_6->setIconType("sagital");

    m_gridIcon2x3_2_1->setIconType("axial");
    m_gridIcon2x3_2_2->setIconType("axial");
    m_gridIcon2x3_2_3->setIconType("coronal");
    m_gridIcon2x3_2_4->setIconType("coronal");
    m_gridIcon2x3_2_5->setIconType("sagital");
    m_gridIcon2x3_2_6->setIconType("sagital");

    m_gridIcon3x3_1->setIconType("axial");
    m_gridIcon3x3_2->setIconType("axial");
    m_gridIcon3x3_3->setIconType("axial");
    m_gridIcon3x3_4->setIconType("coronal");
    m_gridIcon3x3_5->setIconType("coronal");
    m_gridIcon3x3_6->setIconType("coronal");
    m_gridIcon3x3_7->setIconType("sagital");
    m_gridIcon3x3_8->setIconType("sagital");
    m_gridIcon3x3_9->setIconType("sagital");

    m_gridIconMprRight_1->setIconType("axial");
    m_gridIconMprRight_2->setIconType("sagital");
    m_gridIconMprRight_3->setIconType("coronal");

    connect(m_item2x1First, &ItemMenu::isSelected, this, &QFusionLayoutWidget::layout2x1FirstRequested);
    connect(m_item2x1Second, &ItemMenu::isSelected, this, &QFusionLayoutWidget::layout2x1SecondRequested);
    connect(m_item3x1, &ItemMenu::isSelected, this, &QFusionLayoutWidget::layout3x1Requested);
    connect(m_item2x3First, &ItemMenu::isSelected, this, &QFusionLayoutWidget::layout2x3FirstRequested);
    connect(m_item2x3Second, &ItemMenu::isSelected, this, &QFusionLayoutWidget::layout2x3SecondRequested);
    connect(m_item3x3, &ItemMenu::isSelected, this, &QFusionLayoutWidget::layout3x3Requested);
    connect(m_itemMprRight, &ItemMenu::isSelected, this, &QFusionLayoutWidget::layoutMprRightRequested);
}

QFusionLayoutWidget::~QFusionLayoutWidget()
{
}

void QFusionLayoutWidget::setModalities(const QString &modality1, const QString &modality2)
{
    m_label2x1First->setText(tr("2x1 %1").arg(modality1));
    m_label2x1Second->setText(tr("2x1 %1").arg(modality2));
    m_label2x3First->setText(tr("2x3 %1").arg(modality1));
    m_label2x3Second->setText(tr("2x3 %1").arg(modality2));
}

void QFusionLayoutWidget::setCurrentAnatomicalPlane(const AnatomicalPlane &anatomicalPlane)
{
    QString iconType;

    switch (anatomicalPlane)
    {
        case AnatomicalPlane::Axial:
            iconType = "axial";
            break;
        case AnatomicalPlane::Coronal:
            iconType = "coronal";
            break;
        case AnatomicalPlane::Sagittal:
            iconType = "sagital";
            break;
        default:
            
            return;
    }

    m_gridIcon2x1_1_1->setIconType(iconType);
    m_gridIcon2x1_1_2->setIconType(iconType);

    m_gridIcon2x1_2_1->setIconType(iconType);
    m_gridIcon2x1_2_2->setIconType(iconType);

    m_gridIcon3x1_1->setIconType(iconType);
    m_gridIcon3x1_2->setIconType(iconType);
    m_gridIcon3x1_3->setIconType(iconType);
}

} 
