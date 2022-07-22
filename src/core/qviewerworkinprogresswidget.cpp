#include "qviewerworkinprogresswidget.h"

#include <QMovie>

namespace dview {

QViewerWorkInProgressWidget::QViewerWorkInProgressWidget(QWidget *parent)
 : QWidget(parent)
{
    this->setupUi(this);

    m_progressBarAnimation = new QMovie(this);
    m_progressBarAnimation->setFileName(":/images/animations/downloading.gif");
    m_progressBarLabel->setMovie(m_progressBarAnimation);


    this->reset();
}

void QViewerWorkInProgressWidget::reset()
{
    this->resetProgressWidgets();
    m_headerLabel->setText("");
    m_errorLabel->setText("");
}

void QViewerWorkInProgressWidget::setTitle(const QString &text)
{
    m_headerLabel->setText(text);
}

void QViewerWorkInProgressWidget::showError(const QString &errorText)
{
    this->resetProgressWidgets();
    m_progressBarLabel->hide();
    m_errorLabel->setText(errorText);
}

void QViewerWorkInProgressWidget::updateProgress(int progress)
{
    m_progressLabel->setText(tr(" (%1\%)").arg(progress));
}

void QViewerWorkInProgressWidget::showEvent(QShowEvent *event)
{
    Q_UNUSED(event);
    m_progressBarAnimation->start();
}

void QViewerWorkInProgressWidget::hideEvent(QHideEvent *event)
{
    Q_UNUSED(event);
    m_progressBarAnimation->setPaused(true);
}

void QViewerWorkInProgressWidget::resetProgressWidgets()
{
    m_progressBarLabel->show();
    m_progressLabel->setText("");
}

} 
