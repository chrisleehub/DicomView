#ifndef DVIEWQTHICKSLABWIDGET_H
#define DVIEWQTHICKSLABWIDGET_H

#include "ui_qthickslabwidgetbase.h"

namespace dview {

class Q2DViewer;

 
                                                                                                                                             
  
class QThickSlabWidget : public QWidget, private Ui::QThickSlabWidgetBase {

    Q_OBJECT

public:
    explicit QThickSlabWidget(QWidget *parent = nullptr);
    ~QThickSlabWidget() override;

    
    
    void link(Q2DViewer *viewer);

    
    void unlink();

    
    int getFixedWidth() const;
    
    void setFoldable(bool foldable);

signals:
    
    void maximumThicknessModeToggled(bool checked);
    
    void ensureVisible();

protected:
    
    void showEvent(QShowEvent *event) override;

private:
    
    void showOptions(bool emitEnsureVisible);
    
    void hideOptions();

    
    void createConnections();
    
    void removeConnections();

    
    void updateMaximumThickness();

    
    bool isThickSlabEnabled() const;

private slots:
    
    void setThickSlabEnabled(bool enabled);

    
    void applyProjectionMode(int index);

    
    void applyThickness(double thickness);

    
    void setMaximumThicknessEnabled(bool enabled);

    
    void onVolumeChanged();

    
    void onViewChanged();

private:
    
    Q2DViewer *m_viewer;
    
    bool m_firstShow;
    
    bool m_firstOptionsShow;

    
    int m_fixedWidth;
    
    bool m_foldable;

};

}

#endif
