#ifndef DVIEWQRELEASENOTES_H
#define DVIEWQRELEASENOTES_H

#include "ui_qreleasenotesbase.h"

#include <QWidget>

class QNetworkReply;

namespace dview {

 
                                                                                                                 
                                                
   
class QReleaseNotes : public QWidget, Ui::QReleaseNotesBase {
Q_OBJECT

public:
    
    
    QReleaseNotes(QWidget *parent = 0);
    
    ~QReleaseNotes();
    
    bool isDontShowAnymoreChecked();
    
    void setDontShowVisible(bool visible);
    
    
    void showIfUrlLoadsSuccessfully(const QUrl &url);

protected:
    
    void closeEvent(QCloseEvent *event);

protected slots:
    
    void loadFinished();
};

} 

#endif 
