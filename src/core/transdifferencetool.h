#ifndef DVIEWTRANSDIFFERENCETOOL_H
#define DVIEWTRANSDIFFERENCETOOL_H

#include <QPoint>

#include "tool.h"

namespace dview {

class Q2DViewer;
class TransDifferenceToolData;

class TransDifferenceTool : public Tool {
Q_OBJECT
public:
    
    enum { None, Moving };

    explicit TransDifferenceTool(QViewer *viewer, QObject *parent = nullptr);
    ~TransDifferenceTool() override;

    void handleEvent(unsigned long eventID) override;

    
    ToolData* getToolData() const override;

    
    void setToolData(ToolData *data) override;

    
    void initializeDifferenceImage();

    
    void setSingleDifferenceImage(int dx, int dy);

private slots:
    
    void startTransDifference();

    
    void doTransDifference();

    
    void endTransDifference();

    
    void computeSingleDifferenceImage(int dx, int dy, int slice = -1);

    
    void increaseSingleDifferenceImage(int dx, int dy);

private:
    
    TransDifferenceToolData *m_myData;

    
    Q2DViewer *m_2DViewer;

    
    QPoint m_startPosition;
    int m_dx, m_dy;

    
    int m_state;
};

}

#endif
