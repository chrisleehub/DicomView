#ifndef DVIEWQDICOMDUMPTAGLIST_H
#define DVIEWQDICOMDUMPTAGLIST_H

#include "ui_qdicomdumpbrowserbase.h"
#include "dicomtag.h"
#include "dicomtagreader.h"

namespace dview {

class Image;
class DICOMValueAttribute;
class DICOMSequenceAttribute;
class DICOMDumpDefaultTags;

 
                                                                                                                      
                                                                                                                                                
   
class QDICOMDumpBrowser : public QDialog, private Ui::QDICOMDumpBrowserBase {
Q_OBJECT
public:
    QDICOMDumpBrowser(QWidget *parent = 0);
    ~QDICOMDumpBrowser();

    
    void setCurrentDisplayedImage(Image *currentImage);

public slots:
    
    void searchTag(const QString &textToSearch, bool highlightOnly = false);

private slots:
    
    void onTabChange(int index);

private:
    
    void createConnections();

    
    void addLeaf(QTreeWidgetItem *trunkTreeItem, DICOMValueAttribute *value);

    
    void addBranch(QTreeWidgetItem *trunkTreeItem, DICOMSequenceAttribute *sequence);

    
    void clearSearch();

    
    void initializeQTrees(const DICOMTagReader &dicomReader);

    
    void hideNonDefaultTags(const DICOMTagReader &dicomReader);

    
    DICOMDumpDefaultTags* getDICOMDumpDefaultTags(const DICOMTagReader &dicomReader);

private slots:
    
    void updateSearch();

private:
    QString m_lastImagePathDICOMDumpDisplayed;
};

}

#endif
