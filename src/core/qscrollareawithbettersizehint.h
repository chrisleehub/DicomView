#ifndef DVIEW_QSCROLLAREAWITHBETTERSIZEHINT_H
#define DVIEW_QSCROLLAREAWITHBETTERSIZEHINT_H

#include <QScrollArea>

namespace dview {

 
                                                                                                                                                            
                                 
  
                                                                                                                     
  
class QScrollAreaWithBetterSizeHint : public QScrollArea
{
    Q_OBJECT
public:
    explicit QScrollAreaWithBetterSizeHint(QWidget *parent = nullptr);

    
    QSize sizeHint() const override;

protected:
    
    void resizeEvent(QResizeEvent *event) override;

};

} 

#endif 
