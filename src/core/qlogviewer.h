#ifndef DVIEWQLOGVIEWER_H
#define DVIEWQLOGVIEWER_H

#include "ui_qlogviewerbase.h"

namespace dview {

class QLogViewer : public QDialog, private Ui::QLogViewerBase {
Q_OBJECT
public:
    QLogViewer(QWidget *parent = 0);

    ~QLogViewer();

public slots:
    
    void saveLogFileAs();

    
    void updateData();

private slots:
    
    void createConnections();

private:
    void writeSettings();
    void readSettings();
};

}

#endif
