#ifndef DVIEWQMODALITIESSELECTORGROUPBOX_H
#define DVIEWQMODALITIESSELECTORGROUPBOX_H

#include "ui_qmodalitiesselectorgroupboxbase.h"

class QButtonGroup;

namespace dview {

 
                                        
  
class QModalitiesSelectorGroupBox : public QGroupBox, private Ui::QModalitiesSelectorGroupBoxBase {
Q_OBJECT
public:
    QModalitiesSelectorGroupBox(QWidget *parent = 0);
    ~QModalitiesSelectorGroupBox();

    
    void enableAllModalitiesCheckBox(bool enable);
    void enableOtherModalitiesCheckBox(bool enable);
    
    
    void clear();
    
    
    void setExclusive(bool exlusive);

    
    QStringList getCheckedModalities();

    
    void checkModalities(const QStringList &modalities);

    
    void setAllModalitiesCheckBoxChecked(bool checked);

    
    bool isAllModalitiesCheckBoxChecked() const;

signals:
    
    void checkedModalitiesChanged(const QStringList &checkedModalities);

private:
    void initialize();

private slots:
    
    void onCheckBoxClicked();

private:
    
    QButtonGroup *m_buttonGroup;
};

} 

#endif
